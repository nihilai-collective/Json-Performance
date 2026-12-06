
----
### CitmCatalog Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10129.8 | 2.19717 | 32.8709ms | 3223 | 4890 | 217347 | 303.431 | 1.41953 | 1(Win) | true |
| simdjson (reflection) | 9312.03 | 2.04599 | 36.514ms | 3223 | 4890 | 223023 | 330.078 | 0.308756 | 2(Loss) | true |
| Glaze | 2169.31 | 0.707769 | 143.485ms | 3223 | 2560 | 257455 | 1416.9 | 0.546409 | 3(Loss) | true |
