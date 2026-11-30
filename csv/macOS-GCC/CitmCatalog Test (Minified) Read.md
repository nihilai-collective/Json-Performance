
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1811.59 | 0.389348 | 6616.1ms | 500299 | 320 | 3.36485e+08 | 263372 | 0.300116 | 1(Win) | true |
| Jsonifier (two-stage) | 1307.9 | 0.667495 | 9405.52ms | 500299 | 40 | 2.37173e+08 | 364800 | 0.201575 | 2(Loss) | true |
| Glaze | 1276.92 | 0.367351 | 10135ms | 500299 | 40 | 7.53627e+07 | 373651 | 1.1686 | 3(Loss) | true |
| simdjson (ondemand) | 1050.29 | 0.446531 | 5782.36ms | 500299 | 320 | 1.31673e+09 | 454278 | 0.210353 | 4(Loss) | true |
| simdjson (reflection) | 1021.93 | 0.397446 | 5752.33ms | 500299 | 160 | 5.50926e+08 | 466883 | 1.04247 | 5(Loss) | true |
