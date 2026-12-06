
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1741.98 | 0.882878 | 6390.44ms | 500299 | 80 | 4.67804e+08 | 273896 | 0.460164 | 1(Win) | true |
| Jsonifier (two-stage) | 1363.62 | 0.296498 | 9024.79ms | 500299 | 320 | 3.44405e+08 | 349895 | 0.328224 | 2(Loss) | true |
| Glaze | 971.469 | 1.3153 | 5592.56ms | 500299 | 30 | 1.2519e+09 | 491135 | 0.0512156 | 3(Loss) | true |
| simdjson (ondemand) | 687.604 | 0.723895 | 8196.65ms | 500299 | 320 | 8.07389e+09 | 693891 | 0.872248 | 4(Loss) | true |
