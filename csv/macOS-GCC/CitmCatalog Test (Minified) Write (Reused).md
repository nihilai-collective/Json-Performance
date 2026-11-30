
----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 8505.05 | 0.211784 | 5645.12ms | 500299 | 2560 | 3.61354e+07 | 56098.7 | 0.0365561 | 1(Win) | true |
| Jsonifier | 8460.41 | 0.133519 | 5857.93ms | 500299 | 4890 | 2.7725e+07 | 56394.7 | 0.640314 | 2(Loss) | true |
| Glaze | 2158.16 | 0.43071 | 5699.68ms | 500299 | 320 | 2.90144e+08 | 221078 | 0.00217122 | 3(Loss) | true |
