
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2705.08 | 0.385663 | 6013.44ms | 500299 | 40 | 1.85087e+07 | 176380 | 0.11881 | 1(Win) | true |
| Jsonifier (two-stage) | 1414.75 | 0.345053 | 9677.34ms | 500299 | 640 | 8.66664e+08 | 337248 | 1.75469 | 2(Loss) | true |
| Glaze | 1231.68 | 0.687483 | 5442.25ms | 500299 | 80 | 5.67383e+08 | 387375 | 0.224264 | 3(Loss) | true |
| simdjson (ondemand) | 823.315 | 1.22152 | 8250.06ms | 500299 | 80 | 4.00885e+09 | 579514 | 1.03003 | 4(Loss) | true |
