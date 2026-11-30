
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3126.97 | 0.20237 | 9930.89ms | 1151920 | 1280 | 6.46995e+08 | 351317 | 1.02023 | 1(Win) | true |
| Jsonifier (two-stage) | 2699.89 | 0.955451 | 5659.47ms | 1151920 | 80 | 1.2091e+09 | 406890 | 2.57727 | 2(Loss) | true |
| Glaze | 2020.73 | 0.295468 | 7784.65ms | 1151920 | 320 | 8.25656e+08 | 543643 | 2.85009 | 3(Loss) | true |
| simdjson (ondemand) | 1572.75 | 0.253829 | 9415.2ms | 1151920 | 640 | 2.01182e+09 | 698495 | 0.651038 | 4(Loss) | true |
