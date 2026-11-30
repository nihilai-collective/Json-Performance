
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2388.08 | 0.395585 | 6406.74ms | 500299 | 640 | 3.99782e+08 | 199794 | 0.290654 | 1(Win) | true |
| Jsonifier (two-stage) | 1512.91 | 0.237372 | 9191.38ms | 500299 | 1280 | 7.17298e+08 | 315367 | 0.305911 | 2(Loss) | true |
| Glaze | 1470.51 | 0.438878 | 9229.53ms | 500299 | 40 | 8.11097e+07 | 324461 | 0.638278 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1164.12 | 0.463499 | 5766.99ms | 500299 | 160 | 5.77405e+08 | 409856 | 0.166579 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1147.03 | 1.05345 | 5880.63ms | 500299 | 40 | 7.68064e+08 | 415962 | 0.419225 | 4(Tie) | true |
