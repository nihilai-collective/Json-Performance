
----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9605.03 | 0.0899861 | 5219.69ms | 500299 | 1280 | 2.55754e+06 | 49674.2 | 0.0245661 | 1(Win) | true |
| simdjson (reflection) | 7642.27 | 0.805511 | 6049.59ms | 500299 | 160 | 4.04648e+07 | 62432 | 0.920753 | 2(Loss) | true |
| Glaze | 2361.28 | 0.123071 | 5297.06ms | 500299 | 160 | 9.89453e+06 | 202061 | 0.011087 | 3(Loss) | true |
