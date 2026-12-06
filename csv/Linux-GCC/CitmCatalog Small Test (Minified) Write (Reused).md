
----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9697.05 | 0.0373835 | 34.4084ms | 3223 | 2560 | 35.9453 | 316.972 | 0.458057 | 0.234385 | 1(Win) | true |
| simdjson (reflection) | 8734.29 | 0.0872514 | 37.8557ms | 3223 | 640 | 60.3379 | 351.911 | 0.232755 | 0.261728 | 2(Loss) | true |
| Glaze | 2761.47 | 0.149648 | 117.126ms | 3223 | 80 | 221.958 | 1113.06 | 0.0303126 | 0.875035 | 3(Loss) | true |
