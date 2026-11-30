
----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8822.29 | 1.96399 | 39.6769ms | 3223 | 4890 | 228953 | 348.401 | 2.62694 | 1(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8576.15 | 3.76116 | 40.2319ms | 3223 | 1280 | 232589 | 358.4 | 0.674157 | 1(Tie) | true |
| Glaze | 1999.74 | 0.477665 | 154.518ms | 3223 | 4890 | 263591 | 1537.05 | 1.49545 | 3(Loss) | true |
