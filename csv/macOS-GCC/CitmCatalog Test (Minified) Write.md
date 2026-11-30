
----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 8697.34 | 0.221581 | 5639.74ms | 500299 | 1280 | 1.8913e+07 | 54858.4 | 0.268316 | 1(Win) | true |
| Jsonifier | 8386.69 | 0.248327 | 5957.87ms | 500299 | 1280 | 2.55468e+07 | 56890.4 | 0.735903 | 2(Loss) | true |
| Glaze | 1892.99 | 0.383412 | 6276.67ms | 500299 | 320 | 2.98842e+08 | 252046 | 1.40329 | 3(Loss) | true |
