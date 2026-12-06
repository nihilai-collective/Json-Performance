
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2095.04 | 0.247351 | 5678.46ms | 500299 | 1280 | 4.06173e+08 | 227739 | 0.0197634 | 1(Win) | true |
| Jsonifier (two-stage) | 1372.18 | 0.467279 | 9618.92ms | 500299 | 160 | 4.22389e+08 | 347712 | 1.42533 | 2(Loss) | true |
| Glaze | 1240.18 | 0.186691 | 9577.55ms | 500299 | 1280 | 6.60305e+08 | 384719 | 0.288054 | 3(Loss) | true |
| simdjson (reflection) | 1054.31 | 0.431685 | 5565.25ms | 500299 | 160 | 6.10626e+08 | 452544 | 0.258054 | 4(Loss) | true |
| simdjson (ondemand) | 1039.49 | 0.554114 | 6052.27ms | 500299 | 320 | 2.06998e+09 | 458997 | 0.630005 | 5(Loss) | true |
