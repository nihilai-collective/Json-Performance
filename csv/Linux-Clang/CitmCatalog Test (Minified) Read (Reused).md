
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2603.81 | 0.151138 | 5512.06ms | 500299 | 640 | 4.90868e+07 | 183240 | 0.0764833 | 0.950659 | 1(Win) | true |
| Jsonifier (two-stage) | 2162.19 | 0.0737104 | 6535.17ms | 500299 | 1280 | 3.38639e+07 | 220666 | 0.495683 | 1.14485 | 2(Loss) | true |
| Glaze | 1669.57 | 0.329689 | 8222.8ms | 500299 | 30 | 2.66307e+07 | 285776 | 0.268184 | 1.48274 | 3(Loss) | true |
| simdjson (ondemand) | 1128.87 | 0.230101 | 5790.39ms | 500299 | 30 | 2.83749e+07 | 422656 | 0.118561 | 2.19294 | 4(Loss) | true |
