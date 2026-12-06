
----
### CitmCatalog Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9546.11 | 0.180819 | 5175.25ms | 500299 | 320 | 2.61362e+06 | 49980.8 | 0.00960277 | 1(Win) | true |
| simdjson (reflection) | 9241.97 | 0.258682 | 6071.7ms | 500299 | 80 | 1.42677e+06 | 51625.6 | 0.192523 | 2(Loss) | true |
| Glaze | 2228.95 | 0.0864835 | 5564.57ms | 500299 | 320 | 1.09667e+07 | 214057 | 0.383098 | 3(Loss) | true |
